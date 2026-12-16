      * ==================================================================
      * COPYBOOK : LIMB04T2 - LEVANT BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB04T2.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(16).
           05  LIMB-QUANTITY              PIC S9(9) COMP.
           05  LIMB-REMARKS               PIC X(120).
           05  LIMB-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMB-EXPIRY-DATE           PIC 9(8).
           05  LIMB-EXPIRY-DATE-R REDEFINES LIMB-EXPIRY-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMB-CREATED-TS            PIC X(26).
           05  LIMB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMB-LINE-COUNT            PIC S9(9) COMP.
           05  LIMB-EFFECTIVE-DATE        PIC 9(8).
           05  LIMB-EFFECTIVE-DATE-R REDEFINES LIMB-EFFECTIVE-DATE.
               10  LIMB-YYYY  PIC 9(4).
               10  LIMB-MM    PIC 99.
               10  LIMB-DD    PIC 99.
           05  LIMB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMB-FILLER          PIC X(30).
