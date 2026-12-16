      * ==================================================================
      * COPYBOOK : POLF074O - NORDIC1FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF074O.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(16).
           05  POLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-APPROVED-FLAG         PIC X.
           05  POLF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLF-BROKER-REF            PIC X(14).
           05  POLF-UPDATED-TS            PIC X(26).
           05  POLF-CREATED-BY            PIC X(12).
           05  POLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-EXPIRY-DATE           PIC 9(8).
           05  POLF-EXPIRY-DATE-R REDEFINES POLF-EXPIRY-DATE.
               10  POLF-YYYY  PIC 9(4).
               10  POLF-MM    PIC 99.
               10  POLF-DD    PIC 99.
           05  POLF-TREATY-REF            PIC X(12).
           05  POLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLF-VOYAGE-REF            PIC X(16).
           05  POLF-FILLER          PIC X(16).
