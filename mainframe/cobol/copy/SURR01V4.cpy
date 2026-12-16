      * ==================================================================
      * COPYBOOK : SURR01V4 - AMER REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR01V4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-VESSEL-NAME           PIC X(40).
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-PRIORITY              PIC S9(9) COMP.
           05  SURR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-LIEN-FLAG             PIC X.
           05  SURR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURR-PERIL-CODE            PIC X(4).
           05  SURR-COUNTRY-CODE          PIC X(2).
           05  SURR-EXPIRY-DATE           PIC 9(8).
           05  SURR-EXPIRY-DATE-R REDEFINES SURR-EXPIRY-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-QUANTITY              PIC S9(9) COMP.
           05  SURR-FILLER          PIC X(32).
