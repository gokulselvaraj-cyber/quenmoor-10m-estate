      * ==================================================================
      * COPYBOOK : CLAB021D - AMER BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB021D.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-LIEN-FLAG             PIC X.
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAB-SETTLEMENT-DATE       PIC 9(8).
           05  CLAB-SETTLEMENT-DATE-R REDEFINES CLAB-SETTLEMENT-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAB-CREATED-TS            PIC X(26).
           05  CLAB-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-APPROVED-FLAG         PIC X.
           05  CLAB-PORT-OF-LOADING       PIC X(5).
           05  CLAB-FILLER          PIC X(17).
