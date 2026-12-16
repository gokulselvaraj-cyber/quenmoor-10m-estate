      * ==================================================================
      * COPYBOOK : RESM02K7 - NORDIC MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM02K7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-LIEN-FLAG             PIC X.
           05  RESM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESM-VOYAGE-REF            PIC X(16).
           05  RESM-VESSEL-NAME           PIC X(40).
           05  RESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESM-CREATED-BY            PIC X(12).
           05  RESM-STATUS-CODE           PIC X(3).
           05  RESM-BROKER-REF            PIC X(14).
           05  RESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESM-PERIL-CODE            PIC X(4).
           05  RESM-SETTLEMENT-DATE       PIC 9(8).
           05  RESM-SETTLEMENT-DATE-R REDEFINES RESM-SETTLEMENT-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-EFFECTIVE-DATE        PIC 9(8).
           05  RESM-EFFECTIVE-DATE-R REDEFINES RESM-EFFECTIVE-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-FILLER          PIC X(23).
