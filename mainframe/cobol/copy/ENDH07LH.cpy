      * ==================================================================
      * COPYBOOK : ENDH07LH - IBERIA1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH07LH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(16).
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-CREATED-TS            PIC X(26).
           05  ENDH-EXPIRY-DATE           PIC 9(8).
           05  ENDH-EXPIRY-DATE-R REDEFINES ENDH-EXPIRY-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-TREATY-REF            PIC X(12).
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-UPDATED-TS            PIC X(26).
           05  ENDH-LIEN-FLAG             PIC X.
           05  ENDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
