      * ==================================================================
      * COPYBOOK : JOUS02W2 - IBERIA STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS02W2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-CANCELLED-FLAG        PIC X.
           05  JOUS-VOYAGE-REF            PIC X(16).
           05  JOUS-INSURED-NAME          PIC X(60).
           05  JOUS-LIEN-FLAG             PIC X.
           05  JOUS-PERIL-CODE            PIC X(4).
           05  JOUS-VESSEL-NAME           PIC X(40).
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-PORT-OF-LOADING       PIC X(5).
           05  JOUS-CREATED-TS            PIC X(26).
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-BROKER-REF            PIC X(14).
           05  JOUS-FILLER          PIC X(18).
