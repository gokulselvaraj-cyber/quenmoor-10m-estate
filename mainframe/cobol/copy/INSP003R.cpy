      * ==================================================================
      * COPYBOOK : INSP003R - PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP003R.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-FILLER          PIC X(31).
