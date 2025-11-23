#include "ReadFile.h"

pair<float*,int> ReadFile :: GetFileContent(string filePath)
{
    pair<float*,int> myFile;

    ifstream file_(filePath, std::ifstream::binary);

    if(!file_.is_open()){
        myFile.second = -1;
        cout << "Fail to read file <<" << filePath << ">>" << endl;
        return myFile;
    }

    int linesCount = count(istreambuf_iterator<char>(file_),istreambuf_iterator<char>(), '\n');

    file_.seekg (0, file_.beg);
    string str((istreambuf_iterator<char>(file_)),istreambuf_iterator<char>());

    file_.close();

    myFile.first = new float[linesCount*VERTEX_SIZE];
    myFile.second = linesCount;

    stringstream s_stream(str);

    for(int i=0;i<linesCount*VERTEX_SIZE+1;i++)
    {
        string substr;
        getline(s_stream, substr, ';');
        stringstream convert_aux(substr);
        if(i < linesCount*VERTEX_SIZE)
            convert_aux >> myFile.first[i];
    }

    if(s_stream.good())
        cout << "On file: <<" << filePath << ">> Unable to read all vertexes, check your file format..." << endl;

    return myFile;
}



void ReadFile :: CreateFileWithNormals(string filePath,string saveName)
{
    ifstream fileCheck(saveName, std::ifstream::binary);
    if(fileCheck.is_open()){fileCheck.close(); cout << "Ignoring creation of: " << filePath << endl; return;}

    float* myFile;

    ifstream file_(filePath, std::ifstream::binary);

    if(!file_.is_open()){
        cout << "Fail to read file <<" << filePath << ">>" << endl;
        return;
    }

    int linesCount = count(istreambuf_iterator<char>(file_),istreambuf_iterator<char>(), '\n');

    file_.seekg (0, file_.beg);
    string str((istreambuf_iterator<char>(file_)),istreambuf_iterator<char>());

    file_.close();

    myFile = new float[linesCount*VERTEX_SIZE];

    float vals[PER_LINE_COUNT*3];

    int pos=0,counter=0;
    glm::vec3 v0,v1,v2;

    stringstream s_stream(str);

    for(int i=0;i<linesCount*PER_LINE_COUNT+1;i++)
    {
        string substr;
        getline(s_stream, substr, ';');
        stringstream convert_aux(substr);

        if(counter == PER_LINE_COUNT*3)
        {
            counter = 0;

            v0 = glm::vec3(vals[0],vals[1],vals[2]);
            v1 = glm::vec3(vals[0+PER_LINE_COUNT],vals[1+PER_LINE_COUNT],vals[2+PER_LINE_COUNT]);
            v2 = glm::vec3(vals[0+PER_LINE_COUNT*2],vals[1+PER_LINE_COUNT*2],vals[2+PER_LINE_COUNT*2]);
            glm::vec3 normal = GetNormalVec(v0,v1,v2);

            for(int x=0;x<=PER_LINE_COUNT*3;x++)
            {
                if(x != 0 && x % PER_LINE_COUNT ==0) //if(x == PER_LINE_COUNT || x == PER_LINE_COUNT*2 || x == PER_LINE_COUNT*3)
                {
                    myFile[pos++] = normal.x;
                    myFile[pos++] = normal.y;
                    myFile[pos++] = normal.z;
                }
                if(x < PER_LINE_COUNT*3) myFile[pos++] = vals[x];
            }
        }

        if(i < linesCount*PER_LINE_COUNT)
            convert_aux >> vals[counter++];
    }

    cout << filePath << "\t Values count: " << pos << endl;

    if(s_stream.good())
        cout << "On file: <<" << filePath << ">> Unable to read all vertexes, check your file format..." << endl;

    string newFile = "";
    int cont =0;

    for(int i=0;i<VERTEX_SIZE*linesCount;i++)
    {
        std::ostringstream ss;
        ss << myFile[i];
        newFile += (ss.str() + ";");
        if(cont == 10){ newFile += '\n'; cont = 0;}
        else cont++;
    }

    delete myFile;

    cout << "Saving on: " << saveName << endl;

    std::ofstream out(saveName);
    out << newFile;
    out.close();
}

glm::vec3 ReadFile::GetNormalVec(glm::vec3 v0,glm::vec3 v1,glm::vec3 v2)
{
    return glm::normalize(glm::cross(v1 - v0,v2 - v0));
}



/*

pair<float*,int> ReadFile :: GetFileContent(string filePath)
{
    pair<float*,int> myFile;

    ifstream file_(filePath, std::ifstream::binary);

    if(!file_.is_open()){
        myFile.second = -1;
        cout << "Fail to read file <<" << filePath << ">>" << endl;
        return myFile;
    }

    int linesCount = count(istreambuf_iterator<char>(file_),istreambuf_iterator<char>(), '\n');

    file_.seekg (0, file_.beg);
    string str((istreambuf_iterator<char>(file_)),istreambuf_iterator<char>());

    file_.close();


    float* fileValues = new float[linesCount*PER_LINE_COUNT];

    stringstream s_stream(str);

    for(int i=0;i<linesCount*PER_LINE_COUNT+1;i++)
    {
        string substr;
        getline(s_stream, substr, ';');
        stringstream convert_aux(substr);
        if(i<linesCount*PER_LINE_COUNT)
            convert_aux >> fileValues[i];
    }

    glm::vec3 v0,v1,v2;
    glm::vec3 *normals = new glm::vec3[linesCount];
    int normalPos=0;

    for(int i=0,cont=0;i<linesCount;i++,cont++)
    {
        if(cont ==0)
            v0 = glm::vec3(fileValues[0+i*PER_LINE_COUNT],fileValues[1+i*PER_LINE_COUNT],fileValues[2+i*PER_LINE_COUNT]);
        else if(cont == 1)
            v1 = glm::vec3(fileValues[0+i*PER_LINE_COUNT],fileValues[1+i*PER_LINE_COUNT],fileValues[2+i*PER_LINE_COUNT]);
        else if(cont == 2)
            v2 = glm::vec3(fileValues[0+i*PER_LINE_COUNT],fileValues[1+i*PER_LINE_COUNT],fileValues[2+i*PER_LINE_COUNT]);
        else
        {
            cont = 0;
            normals[normalPos++] = GetNormalVec(v0,v1,v2);
        }
    }

    myFile.first = new float[linesCount*VERTEX_SIZE];
    myFile.second = linesCount;

    for(int i=0;i<linesCount;i++)
    {
        for(int j=0;j<PER_LINE_COUNT+1;j++)
        {
            if(j < PER_LINE_COUNT)
                myFile.first[j+i*VERTEX_SIZE] = fileValues[j+i*PER_LINE_COUNT];
            else
            {
                myFile.first[i*11 + PER_LINE_COUNT] = normals[i].x;
                myFile.first[i*11 + PER_LINE_COUNT+1] = normals[i].y;
                myFile.first[i*11 + PER_LINE_COUNT+2] = normals[i].z;
            }
        }
    }

    delete fileValues;
    delete normals;

    if(s_stream.good())
        cout << "Unable to read all vertexes, check your file format..." << endl;

    return myFile;
}

*/
