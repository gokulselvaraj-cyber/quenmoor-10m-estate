      * ==================================================================
      * COPYBOOK : STAB05LL - APAC1BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB05LL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(10).
           05  STAB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAB-CONTACT-EMAIL         PIC X(80).
           05  STAB-TREATY-REF            PIC X(12).
           05  STAB-PORT-OF-LOADING       PIC X(5).
           05  STAB-CANCELLED-FLAG        PIC X.
           05  STAB-CREATED-BY            PIC X(12).
           05  STAB-SURVEYOR-REF          PIC X(12).
           05  STAB-CARGO-CLASS           PIC X(4).
           05  STAB-VESSEL-NAME           PIC X(40).
           05  STAB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAB-PORT-OF-DISCHARGE     PIC X(5).
           05  STAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAB-FILLER          PIC X(25).
