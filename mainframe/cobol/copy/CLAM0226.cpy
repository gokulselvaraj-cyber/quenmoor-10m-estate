      * ==================================================================
      * COPYBOOK : CLAM0226 - AMER MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM0226.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAM-QUANTITY              PIC S9(9) COMP.
           05  CLAM-STATUS-CODE           PIC X(3).
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAM-VESSEL-NAME           PIC X(40).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-EXPIRY-DATE           PIC 9(8).
           05  CLAM-EXPIRY-DATE-R REDEFINES CLAM-EXPIRY-DATE.
               10  CLAM-YYYY  PIC 9(4).
               10  CLAM-MM    PIC 99.
               10  CLAM-DD    PIC 99.
           05  CLAM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAM-FILLER          PIC X(22).
