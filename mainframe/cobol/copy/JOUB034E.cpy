      * ==================================================================
      * COPYBOOK : JOUB034E - IBERIA BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB034E.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(10).
           05  JOUB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUB-SETTLEMENT-DATE       PIC 9(8).
           05  JOUB-SETTLEMENT-DATE-R REDEFINES JOUB-SETTLEMENT-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-CREATED-BY            PIC X(12).
           05  JOUB-VOYAGE-REF            PIC X(16).
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUB-VESSEL-NAME           PIC X(40).
           05  JOUB-FILLER          PIC X(30).
