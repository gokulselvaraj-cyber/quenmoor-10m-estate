      * ==================================================================
      * COPYBOOK : SURI04ES - BALTIC INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI04ES.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(16).
           05  SURI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURI-SETTLEMENT-DATE       PIC 9(8).
           05  SURI-SETTLEMENT-DATE-R REDEFINES SURI-SETTLEMENT-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURI-BROKER-REF            PIC X(14).
           05  SURI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURI-PORT-OF-LOADING       PIC X(5).
           05  SURI-VESSEL-NAME           PIC X(40).
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-CANCELLED-FLAG        PIC X.
           05  SURI-SURVEYOR-REF          PIC X(12).
           05  SURI-FILLER          PIC X(20).
