      * ==================================================================
      * COPYBOOK : POLS06UO - NORDIC1STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS06UO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLS-EXPIRY-DATE           PIC 9(8).
           05  POLS-EXPIRY-DATE-R REDEFINES POLS-EXPIRY-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-SURVEYOR-REF          PIC X(12).
           05  POLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLS-APPROVED-FLAG         PIC X.
           05  POLS-PRIORITY              PIC S9(9) COMP.
           05  POLS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLS-COUNTRY-CODE          PIC X(2).
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-CREATED-BY            PIC X(12).
           05  POLS-FILLER          PIC X(16).
