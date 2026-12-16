      * ==================================================================
      * COPYBOOK : HOLC02AN - NORDIC CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC02AN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-PRIORITY              PIC S9(9) COMP.
           05  HOLC-COUNTRY-CODE          PIC X(2).
           05  HOLC-CONTACT-EMAIL         PIC X(80).
           05  HOLC-CARGO-CLASS           PIC X(4).
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-CANCELLED-FLAG        PIC X.
           05  HOLC-SURVEYOR-REF          PIC X(12).
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLC-FILLER          PIC X(39).
