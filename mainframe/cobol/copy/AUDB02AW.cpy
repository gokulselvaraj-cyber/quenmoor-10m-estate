      * ==================================================================
      * COPYBOOK : AUDB02AW - NORDIC BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB02AW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(10).
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-CANCELLED-FLAG        PIC X.
           05  AUDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDB-VESSEL-NAME           PIC X(40).
           05  AUDB-QUANTITY              PIC S9(9) COMP.
           05  AUDB-CARGO-CLASS           PIC X(4).
           05  AUDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-CONTACT-EMAIL         PIC X(80).
           05  AUDB-FILLER          PIC X(24).
