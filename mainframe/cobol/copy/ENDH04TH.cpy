      * ==================================================================
      * COPYBOOK : ENDH04TH - LEVANT HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH04TH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(12).
           05  ENDH-EXPIRY-DATE           PIC 9(8).
           05  ENDH-EXPIRY-DATE-R REDEFINES ENDH-EXPIRY-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-COUNTRY-CODE          PIC X(2).
           05  ENDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDH-INSURED-NAME          PIC X(60).
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-LINE-COUNT            PIC S9(9) COMP.
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
