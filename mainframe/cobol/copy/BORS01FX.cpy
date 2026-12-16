      * ==================================================================
      * COPYBOOK : BORS01FX - APAC STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS01FX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(10).
           05  BORS-VESSEL-NAME           PIC X(40).
           05  BORS-CONTACT-EMAIL         PIC X(80).
           05  BORS-TREATY-REF            PIC X(12).
           05  BORS-PORT-OF-DISCHARGE     PIC X(5).
           05  BORS-PORT-OF-LOADING       PIC X(5).
           05  BORS-LIEN-FLAG             PIC X.
           05  BORS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BORS-EXPIRY-DATE           PIC 9(8).
           05  BORS-EXPIRY-DATE-R REDEFINES BORS-EXPIRY-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-INSURED-NAME          PIC X(60).
           05  BORS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORS-FILLER          PIC X(37).
