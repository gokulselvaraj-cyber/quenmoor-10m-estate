      * ==================================================================
      * COPYBOOK : PERR07AJ - IBERIA1REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR07AJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(16).
           05  PERR-CARGO-CLASS           PIC X(4).
           05  PERR-CANCELLED-FLAG        PIC X.
           05  PERR-INSURED-NAME          PIC X(60).
           05  PERR-CONTACT-EMAIL         PIC X(80).
           05  PERR-STATUS-CODE           PIC X(3).
           05  PERR-SURVEYOR-REF          PIC X(12).
           05  PERR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERR-VOYAGE-REF            PIC X(16).
           05  PERR-FILLER          PIC X(35).
