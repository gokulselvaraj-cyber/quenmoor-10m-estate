      * ==================================================================
      * COPYBOOK : SLIT02WT - IBERIA TRANSIT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIT02WT.
           05  SLIT-REC-TYPE        PIC X(2).
           05  SLIT-SLIP-NO               PIC X(12).
           05  SLIT-TRANSIT-REF           PIC X(16).
           05  SLIT-CONTACT-EMAIL         PIC X(80).
           05  SLIT-INSURED-NAME          PIC X(60).
           05  SLIT-SURVEYOR-REF          PIC X(12).
           05  SLIT-PORT-OF-LOADING       PIC X(5).
           05  SLIT-BROKER-REF            PIC X(14).
           05  SLIT-LINE-COUNT            PIC S9(9) COMP.
           05  SLIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIT-UPDATED-TS            PIC X(26).
           05  SLIT-EXPIRY-DATE           PIC 9(8).
           05  SLIT-EXPIRY-DATE-R REDEFINES SLIT-EXPIRY-DATE.
               10  SLIT-YYYY  PIC 9(4).
               10  SLIT-MM    PIC 99.
               10  SLIT-DD    PIC 99.
           05  SLIT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIT-FILLER          PIC X(21).
