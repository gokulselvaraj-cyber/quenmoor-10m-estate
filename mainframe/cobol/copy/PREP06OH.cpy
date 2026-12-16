      * ==================================================================
      * COPYBOOK : PREP06OH - NORDIC1PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP06OH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-LIEN-FLAG             PIC X.
           05  PREP-CONTACT-EMAIL         PIC X(80).
           05  PREP-CREATED-BY            PIC X(12).
           05  PREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREP-VOYAGE-REF            PIC X(16).
           05  PREP-CANCELLED-FLAG        PIC X.
           05  PREP-EFFECTIVE-DATE        PIC 9(8).
           05  PREP-EFFECTIVE-DATE-R REDEFINES PREP-EFFECTIVE-DATE.
               10  PREP-YYYY  PIC 9(4).
               10  PREP-MM    PIC 99.
               10  PREP-DD    PIC 99.
           05  PREP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-PERIL-CODE            PIC X(4).
           05  PREP-FILLER          PIC X(33).
