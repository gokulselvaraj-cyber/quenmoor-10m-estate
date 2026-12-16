      * ==================================================================
      * COPYBOOK : RECR03WK - BALTIC REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR03WK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-CONTACT-EMAIL         PIC X(80).
           05  RECR-EFFECTIVE-DATE        PIC 9(8).
           05  RECR-EFFECTIVE-DATE-R REDEFINES RECR-EFFECTIVE-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-CARGO-CLASS           PIC X(4).
           05  RECR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECR-FILLER          PIC X(36).
