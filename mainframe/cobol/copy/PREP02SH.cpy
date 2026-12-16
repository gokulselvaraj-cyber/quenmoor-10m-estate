      * ==================================================================
      * COPYBOOK : PREP02SH - IBERIA PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP02SH.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(12).
           05  PREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREP-APPROVED-FLAG         PIC X.
           05  PREP-PORT-OF-LOADING       PIC X(5).
           05  PREP-PERIL-CODE            PIC X(4).
           05  PREP-INSURED-NAME          PIC X(60).
           05  PREP-COUNTRY-CODE          PIC X(2).
           05  PREP-LINE-COUNT            PIC S9(9) COMP.
           05  PREP-FILLER          PIC X(33).
