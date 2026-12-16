      * ==================================================================
      * COPYBOOK : SURC049S - BALTIC CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC049S.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(16).
           05  SURC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURC-PRIORITY              PIC S9(9) COMP.
           05  SURC-PORT-OF-LOADING       PIC X(5).
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-REMARKS               PIC X(120).
           05  SURC-LIEN-FLAG             PIC X.
           05  SURC-PORT-OF-DISCHARGE     PIC X(5).
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-FILLER          PIC X(32).
