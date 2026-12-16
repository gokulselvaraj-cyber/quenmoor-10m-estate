      * ==================================================================
      * COPYBOOK : CLAB035D - IBERIA BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB035D.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-VESSEL-NAME           PIC X(40).
           05  CLAB-REMARKS               PIC X(120).
           05  CLAB-CONTACT-EMAIL         PIC X(80).
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAB-LINE-COUNT            PIC S9(9) COMP.
           05  CLAB-CURRENCY-CODE         PIC X(3).
           05  CLAB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAB-CREATED-BY            PIC X(12).
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-FILLER          PIC X(17).
