      * ==================================================================
      * COPYBOOK : INSM01LS - APAC MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM01LS.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-TREATY-REF            PIC X(12).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-FILLER          PIC X(32).
