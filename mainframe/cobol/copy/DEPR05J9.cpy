      * ==================================================================
      * COPYBOOK : DEPR05J9 - EMEA1REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR05J9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(16).
           05  DEPR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPR-LIEN-FLAG             PIC X.
           05  DEPR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPR-BROKER-REF            PIC X(14).
           05  DEPR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-EXPIRY-DATE           PIC 9(8).
           05  DEPR-EXPIRY-DATE-R REDEFINES DEPR-EXPIRY-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-QUANTITY              PIC S9(9) COMP.
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-TREATY-REF            PIC X(12).
           05  DEPR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-FILLER          PIC X(37).
