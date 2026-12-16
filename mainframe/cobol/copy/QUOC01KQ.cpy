      * ==================================================================
      * COPYBOOK : QUOC01KQ - APAC CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC01KQ.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(12).
           05  QUOC-CONTACT-EMAIL         PIC X(80).
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-INSURED-NAME          PIC X(60).
           05  QUOC-PRIORITY              PIC S9(9) COMP.
           05  QUOC-SURVEYOR-REF          PIC X(12).
           05  QUOC-VOYAGE-REF            PIC X(16).
           05  QUOC-CREATED-TS            PIC X(26).
           05  QUOC-PERIL-CODE            PIC X(4).
           05  QUOC-STATUS-CODE           PIC X(3).
           05  QUOC-UPDATED-TS            PIC X(26).
           05  QUOC-FILLER          PIC X(18).
