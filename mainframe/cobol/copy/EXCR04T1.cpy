      * ==================================================================
      * COPYBOOK : EXCR04T1 - LEVANT REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR04T1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-BROKER-REF            PIC X(14).
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-EFFECTIVE-DATE        PIC 9(8).
           05  EXCR-EFFECTIVE-DATE-R REDEFINES EXCR-EFFECTIVE-DATE.
               10  EXCR-YYYY  PIC 9(4).
               10  EXCR-MM    PIC 99.
               10  EXCR-DD    PIC 99.
           05  EXCR-PRIORITY              PIC S9(9) COMP.
           05  EXCR-CREATED-TS            PIC X(26).
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-FILLER          PIC X(29).
