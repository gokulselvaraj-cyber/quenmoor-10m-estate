      * ==================================================================
      * COPYBOOK : VOYR02LO - NORDIC REINSURANCE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYR02LO.
           05  VOYR-REC-TYPE        PIC X(2).
           05  VOYR-VOYAGE-NO             PIC X(12).
           05  VOYR-REINSURANCE-REF       PIC X(12).
           05  VOYR-LINE-COUNT            PIC S9(9) COMP.
           05  VOYR-CREATED-TS            PIC X(26).
           05  VOYR-SETTLEMENT-DATE       PIC 9(8).
           05  VOYR-SETTLEMENT-DATE-R REDEFINES VOYR-SETTLEMENT-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-APPROVED-FLAG         PIC X.
           05  VOYR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYR-EFFECTIVE-DATE        PIC 9(8).
           05  VOYR-EFFECTIVE-DATE-R REDEFINES VOYR-EFFECTIVE-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-TREATY-REF            PIC X(12).
           05  VOYR-SURVEYOR-REF          PIC X(12).
           05  VOYR-VESSEL-NAME           PIC X(40).
           05  VOYR-VOYAGE-REF            PIC X(16).
           05  VOYR-EXPIRY-DATE           PIC 9(8).
           05  VOYR-EXPIRY-DATE-R REDEFINES VOYR-EXPIRY-DATE.
               10  VOYR-YYYY  PIC 9(4).
               10  VOYR-MM    PIC 99.
               10  VOYR-DD    PIC 99.
           05  VOYR-FILLER          PIC X(28).
