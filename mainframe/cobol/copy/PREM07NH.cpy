      * ==================================================================
      * COPYBOOK : PREM07NH - IBERIA1MARINE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREM07NH.
           05  PREM-REC-TYPE        PIC X(2).
           05  PREM-PREMIUM-NO            PIC X(12).
           05  PREM-MARINE-REF            PIC X(16).
           05  PREM-EFFECTIVE-DATE        PIC 9(8).
           05  PREM-EFFECTIVE-DATE-R REDEFINES PREM-EFFECTIVE-DATE.
               10  PREM-YYYY  PIC 9(4).
               10  PREM-MM    PIC 99.
               10  PREM-DD    PIC 99.
           05  PREM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-STATUS-CODE           PIC X(3).
           05  PREM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREM-SURVEYOR-REF          PIC X(12).
           05  PREM-CANCELLED-FLAG        PIC X.
           05  PREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREM-LINE-COUNT            PIC S9(9) COMP.
           05  PREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREM-CONTACT-EMAIL         PIC X(80).
           05  PREM-FILLER          PIC X(21).
