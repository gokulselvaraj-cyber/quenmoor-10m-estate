      * ==================================================================
      * COPYBOOK : POLF02OO - NORDIC FLEET POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLF02OO.
           05  POLF-REC-TYPE        PIC X(2).
           05  POLF-POLICY-NO             PIC X(12).
           05  POLF-FLEET-REF             PIC X(12).
           05  POLF-INSURED-NAME          PIC X(60).
           05  POLF-TREATY-REF            PIC X(12).
           05  POLF-LINE-COUNT            PIC S9(9) COMP.
           05  POLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLF-EXPIRY-DATE           PIC 9(8).
           05  POLF-EXPIRY-DATE-R REDEFINES POLF-EXPIRY-DATE.
               10  POLF-YYYY  PIC 9(4).
               10  POLF-MM    PIC 99.
               10  POLF-DD    PIC 99.
           05  POLF-COUNTRY-CODE          PIC X(2).
           05  POLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLF-CREATED-BY            PIC X(12).
           05  POLF-PRIORITY              PIC S9(9) COMP.
           05  POLF-FILLER          PIC X(16).
