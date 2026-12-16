      * ==================================================================
      * COPYBOOK : ALLF07TM - GULF1FLEET ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLF07TM.
           05  ALLF-REC-TYPE        PIC X(2).
           05  ALLF-ALLOCATION-NO         PIC X(12).
           05  ALLF-FLEET-REF             PIC X(12).
           05  ALLF-TREATY-REF            PIC X(12).
           05  ALLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLF-VOYAGE-REF            PIC X(16).
           05  ALLF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLF-LIEN-FLAG             PIC X.
           05  ALLF-APPROVED-FLAG         PIC X.
           05  ALLF-STATUS-CODE           PIC X(3).
           05  ALLF-EXPIRY-DATE           PIC 9(8).
           05  ALLF-EXPIRY-DATE-R REDEFINES ALLF-EXPIRY-DATE.
               10  ALLF-YYYY  PIC 9(4).
               10  ALLF-MM    PIC 99.
               10  ALLF-DD    PIC 99.
           05  ALLF-REMARKS               PIC X(120).
           05  ALLF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLF-INSURED-NAME          PIC X(60).
           05  ALLF-FILLER          PIC X(26).
