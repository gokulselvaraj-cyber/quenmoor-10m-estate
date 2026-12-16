      * ==================================================================
      * COPYBOOK : COMT0166 - APAC TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT0166.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(16).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-PORT-OF-LOADING       PIC X(5).
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-COUNTRY-CODE          PIC X(2).
           05  COMT-LINE-COUNT            PIC S9(9) COMP.
           05  COMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMT-TREATY-REF            PIC X(12).
           05  COMT-CREATED-BY            PIC X(12).
           05  COMT-FILLER          PIC X(22).
