      * ==================================================================
      * COPYBOOK : CARP04BW - BALTIC PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP04BW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(16).
           05  CARP-INSURED-NAME          PIC X(60).
           05  CARP-QUANTITY              PIC S9(9) COMP.
           05  CARP-STATUS-CODE           PIC X(3).
           05  CARP-EXPIRY-DATE           PIC 9(8).
           05  CARP-EXPIRY-DATE-R REDEFINES CARP-EXPIRY-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARP-CREATED-BY            PIC X(12).
           05  CARP-PORT-OF-LOADING       PIC X(5).
           05  CARP-SURVEYOR-REF          PIC X(12).
           05  CARP-FILLER          PIC X(36).
