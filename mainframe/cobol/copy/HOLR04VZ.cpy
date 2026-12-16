      * ==================================================================
      * COPYBOOK : HOLR04VZ - LEVANT REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR04VZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(16).
           05  HOLR-PERIL-CODE            PIC X(4).
           05  HOLR-REMARKS               PIC X(120).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-VESSEL-NAME           PIC X(40).
           05  HOLR-UPDATED-TS            PIC X(26).
           05  HOLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLR-CURRENCY-CODE         PIC X(3).
           05  HOLR-STATUS-CODE           PIC X(3).
           05  HOLR-INSURED-NAME          PIC X(60).
           05  HOLR-LINE-COUNT            PIC S9(9) COMP.
           05  HOLR-FILLER          PIC X(39).
