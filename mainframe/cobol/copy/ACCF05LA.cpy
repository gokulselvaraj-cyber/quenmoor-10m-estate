      * ==================================================================
      * COPYBOOK : ACCF05LA - APAC1FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF05LA.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-LIEN-FLAG             PIC X.
           05  ACCF-PORT-OF-LOADING       PIC X(5).
           05  ACCF-REMARKS               PIC X(120).
           05  ACCF-INSURED-NAME          PIC X(60).
           05  ACCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCF-LINE-COUNT            PIC S9(9) COMP.
           05  ACCF-EXPIRY-DATE           PIC 9(8).
           05  ACCF-EXPIRY-DATE-R REDEFINES ACCF-EXPIRY-DATE.
               10  ACCF-YYYY  PIC 9(4).
               10  ACCF-MM    PIC 99.
               10  ACCF-DD    PIC 99.
           05  ACCF-VOYAGE-REF            PIC X(16).
           05  ACCF-FILLER          PIC X(38).
