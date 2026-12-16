      * ==================================================================
      * COPYBOOK : LINC01FI - APAC CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC01FI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(10).
           05  LINC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINC-VESSEL-NAME           PIC X(40).
           05  LINC-VOYAGE-REF            PIC X(16).
           05  LINC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINC-PRIORITY              PIC S9(9) COMP.
           05  LINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-BROKER-REF            PIC X(14).
           05  LINC-CONTACT-EMAIL         PIC X(80).
           05  LINC-FILLER          PIC X(22).
