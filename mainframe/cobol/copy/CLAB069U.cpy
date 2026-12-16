      * ==================================================================
      * COPYBOOK : CLAB069U - AMER1BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB069U.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(16).
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-LIEN-FLAG             PIC X.
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-FILLER          PIC X(34).
