      * ==================================================================
      * COPYBOOK : SURI076S - NORDIC1INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI076S.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(10).
           05  SURI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-EFFECTIVE-DATE        PIC 9(8).
           05  SURI-EFFECTIVE-DATE-R REDEFINES SURI-EFFECTIVE-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-REMARKS               PIC X(120).
           05  SURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURI-PORT-OF-DISCHARGE     PIC X(5).
           05  SURI-LIEN-FLAG             PIC X.
           05  SURI-FILLER          PIC X(20).
