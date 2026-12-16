      * ==================================================================
      * COPYBOOK : VOYH01Q0 - AMER HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH01Q0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(12).
           05  VOYH-PRIORITY              PIC S9(9) COMP.
           05  VOYH-EXPIRY-DATE           PIC 9(8).
           05  VOYH-EXPIRY-DATE-R REDEFINES VOYH-EXPIRY-DATE.
               10  VOYH-YYYY  PIC 9(4).
               10  VOYH-MM    PIC 99.
               10  VOYH-DD    PIC 99.
           05  VOYH-SURVEYOR-REF          PIC X(12).
           05  VOYH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYH-INSURED-NAME          PIC X(60).
           05  VOYH-APPROVED-FLAG         PIC X.
           05  VOYH-BROKER-REF            PIC X(14).
           05  VOYH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYH-QUANTITY              PIC S9(9) COMP.
           05  VOYH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYH-FILLER          PIC X(16).
