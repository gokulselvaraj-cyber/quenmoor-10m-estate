      * ==================================================================
      * COPYBOOK : ROUI05Q0 - APAC1INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI05Q0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(12).
           05  ROUI-TREATY-REF            PIC X(12).
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-SURVEYOR-REF          PIC X(12).
           05  ROUI-STATUS-CODE           PIC X(3).
           05  ROUI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUI-CREATED-BY            PIC X(12).
           05  ROUI-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUI-VOYAGE-REF            PIC X(16).
           05  ROUI-LIEN-FLAG             PIC X.
           05  ROUI-UPDATED-TS            PIC X(26).
           05  ROUI-EXPIRY-DATE           PIC 9(8).
           05  ROUI-EXPIRY-DATE-R REDEFINES ROUI-EXPIRY-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-FILLER          PIC X(16).
