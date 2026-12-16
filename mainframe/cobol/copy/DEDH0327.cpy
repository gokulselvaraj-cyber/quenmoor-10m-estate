      * ==================================================================
      * COPYBOOK : DEDH0327 - IBERIA HULL DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDH0327.
           05  DEDH-REC-TYPE        PIC X(2).
           05  DEDH-DEDUCTIBLE-NO         PIC X(12).
           05  DEDH-HULL-REF              PIC X(12).
           05  DEDH-CANCELLED-FLAG        PIC X.
           05  DEDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDH-SURVEYOR-REF          PIC X(12).
           05  DEDH-TREATY-REF            PIC X(12).
           05  DEDH-STATUS-CODE           PIC X(3).
           05  DEDH-CONTACT-EMAIL         PIC X(80).
           05  DEDH-LINE-COUNT            PIC S9(9) COMP.
           05  DEDH-VESSEL-NAME           PIC X(40).
           05  DEDH-PORT-OF-LOADING       PIC X(5).
           05  DEDH-FILLER          PIC X(23).
