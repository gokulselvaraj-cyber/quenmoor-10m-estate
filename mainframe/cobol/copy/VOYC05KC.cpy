      * ==================================================================
      * COPYBOOK : VOYC05KC - APAC1CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC05KC.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(16).
           05  VOYC-APPROVED-FLAG         PIC X.
           05  VOYC-CURRENCY-CODE         PIC X(3).
           05  VOYC-SETTLEMENT-DATE       PIC 9(8).
           05  VOYC-SETTLEMENT-DATE-R REDEFINES VOYC-SETTLEMENT-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-LIEN-FLAG             PIC X.
           05  VOYC-CANCELLED-FLAG        PIC X.
           05  VOYC-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYC-PORT-OF-LOADING       PIC X(5).
           05  VOYC-REMARKS               PIC X(120).
           05  VOYC-CARGO-CLASS           PIC X(4).
           05  VOYC-STATUS-CODE           PIC X(3).
           05  VOYC-UPDATED-TS            PIC X(26).
           05  VOYC-FILLER          PIC X(28).
