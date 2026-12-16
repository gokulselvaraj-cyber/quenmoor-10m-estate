      * ==================================================================
      * COPYBOOK : EXCS056D - EMEA1STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS056D.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-CONTACT-EMAIL         PIC X(80).
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-PORT-OF-LOADING       PIC X(5).
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-FILLER          PIC X(29).
