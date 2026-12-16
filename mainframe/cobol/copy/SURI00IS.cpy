      * ==================================================================
      * COPYBOOK : SURI00IS - INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI00IS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(16).
           05  SURI-LIEN-FLAG             PIC X.
           05  SURI-QUANTITY              PIC S9(9) COMP.
           05  SURI-INSURED-NAME          PIC X(60).
           05  SURI-BROKER-REF            PIC X(14).
           05  SURI-REMARKS               PIC X(120).
           05  SURI-TREATY-REF            PIC X(12).
           05  SURI-CANCELLED-FLAG        PIC X.
           05  SURI-FILLER          PIC X(20).
