      * ==================================================================
      * COPYBOOK : VOYO04YO - LEVANT OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO04YO.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(16).
           05  VOYO-INSURED-NAME          PIC X(60).
           05  VOYO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-VESSEL-NAME           PIC X(40).
           05  VOYO-EFFECTIVE-DATE        PIC 9(8).
           05  VOYO-EFFECTIVE-DATE-R REDEFINES VOYO-EFFECTIVE-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-COUNTRY-CODE          PIC X(2).
           05  VOYO-CONTACT-EMAIL         PIC X(80).
           05  VOYO-SETTLEMENT-DATE       PIC 9(8).
           05  VOYO-SETTLEMENT-DATE-R REDEFINES VOYO-SETTLEMENT-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYO-FILLER          PIC X(16).
