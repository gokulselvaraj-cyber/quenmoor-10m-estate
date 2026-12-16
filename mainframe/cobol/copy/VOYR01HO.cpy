      * ==================================================================
      * COPYBOOK : VOYR01HO - APAC REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR01HO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(16).
           05  VOYR-SURVEYOR-REF          PIC X(12).
           05  VOYR-CREATED-BY            PIC X(12).
           05  VOYR-CONTACT-EMAIL         PIC X(80).
           05  VOYR-CURRENCY-CODE         PIC X(3).
           05  VOYR-PRIORITY              PIC S9(9) COMP.
           05  VOYR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYR-SETTLEMENT-DATE       PIC 9(8).
           05  VOYR-SETTLEMENT-DATE-R REDEFINES VOYR-SETTLEMENT-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-UPDATED-TS            PIC X(26).
           05  VOYR-EFFECTIVE-DATE        PIC 9(8).
           05  VOYR-EFFECTIVE-DATE-R REDEFINES VOYR-EFFECTIVE-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-FILLER          PIC X(28).
