      * ==================================================================
      * COPYBOOK : MANR07NB - IBERIA1REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR07NB.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-BROKER-REF            PIC X(14).
           05  MANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANR-LIEN-FLAG             PIC X.
           05  MANR-PORT-OF-LOADING       PIC X(5).
           05  MANR-VOYAGE-REF            PIC X(16).
           05  MANR-VESSEL-NAME           PIC X(40).
           05  MANR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANR-APPROVED-FLAG         PIC X.
           05  MANR-STATUS-CODE           PIC X(3).
           05  MANR-FILLER          PIC X(39).
