      * ==================================================================
      * COPYBOOK : STAI033L - IBERIA INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI033L.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(10).
           05  STAI-CONTACT-EMAIL         PIC X(80).
           05  STAI-SETTLEMENT-DATE       PIC 9(8).
           05  STAI-SETTLEMENT-DATE-R REDEFINES STAI-SETTLEMENT-DATE.
               10  STAI-YYYY  PIC 9(4).
               10  STAI-MM    PIC 99.
               10  STAI-DD    PIC 99.
           05  STAI-REMARKS               PIC X(120).
           05  STAI-TREATY-REF            PIC X(12).
           05  STAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAI-LIEN-FLAG             PIC X.
           05  STAI-BROKER-REF            PIC X(14).
           05  STAI-INSURED-NAME          PIC X(60).
           05  STAI-FILLER          PIC X(25).
