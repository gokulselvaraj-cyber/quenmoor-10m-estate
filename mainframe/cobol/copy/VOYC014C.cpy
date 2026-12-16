      * ==================================================================
      * COPYBOOK : VOYC014C - APAC CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC014C.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(12).
           05  VOYC-VESSEL-NAME           PIC X(40).
           05  VOYC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYC-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYC-PORT-OF-LOADING       PIC X(5).
           05  VOYC-APPROVED-FLAG         PIC X.
           05  VOYC-VOYAGE-REF            PIC X(16).
           05  VOYC-EFFECTIVE-DATE        PIC 9(8).
           05  VOYC-EFFECTIVE-DATE-R REDEFINES VOYC-EFFECTIVE-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-CONTACT-EMAIL         PIC X(80).
           05  VOYC-SETTLEMENT-DATE       PIC 9(8).
           05  VOYC-SETTLEMENT-DATE-R REDEFINES VOYC-SETTLEMENT-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-CARGO-CLASS           PIC X(4).
           05  VOYC-FILLER          PIC X(28).
