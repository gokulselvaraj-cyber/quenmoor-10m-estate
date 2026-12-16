      * ==================================================================
      * COPYBOOK : SURC06HS - AMER1CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC06HS.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(10).
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-LINE-COUNT            PIC S9(9) COMP.
           05  SURC-PORT-OF-LOADING       PIC X(5).
           05  SURC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURC-PRIORITY              PIC S9(9) COMP.
           05  SURC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-CONTACT-EMAIL         PIC X(80).
           05  SURC-TREATY-REF            PIC X(12).
           05  SURC-CANCELLED-FLAG        PIC X.
           05  SURC-FILLER          PIC X(32).
