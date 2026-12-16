      * ==================================================================
      * COPYBOOK : ADJB084Q - GULF1BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB084Q.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(16).
           05  ADJB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJB-SURVEYOR-REF          PIC X(12).
           05  ADJB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJB-UPDATED-TS            PIC X(26).
           05  ADJB-CONTACT-EMAIL         PIC X(80).
           05  ADJB-LINE-COUNT            PIC S9(9) COMP.
           05  ADJB-VOYAGE-REF            PIC X(16).
           05  ADJB-PERIL-CODE            PIC X(4).
           05  ADJB-CANCELLED-FLAG        PIC X.
           05  ADJB-PORT-OF-LOADING       PIC X(5).
           05  ADJB-FILLER          PIC X(18).
