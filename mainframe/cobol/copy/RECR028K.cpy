      * ==================================================================
      * COPYBOOK : RECR028K - NORDIC REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR028K.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-SURVEYOR-REF          PIC X(12).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-CARGO-CLASS           PIC X(4).
           05  RECR-PORT-OF-LOADING       PIC X(5).
           05  RECR-STATUS-CODE           PIC X(3).
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-FILLER          PIC X(36).
