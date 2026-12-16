      * ==================================================================
      * COPYBOOK : JOUS04K2 - LEVANT STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS04K2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(10).
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-CREATED-BY            PIC X(12).
           05  JOUS-TREATY-REF            PIC X(12).
           05  JOUS-PRIORITY              PIC S9(9) COMP.
           05  JOUS-CURRENCY-CODE         PIC X(3).
           05  JOUS-LIEN-FLAG             PIC X.
           05  JOUS-BROKER-REF            PIC X(14).
           05  JOUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUS-PORT-OF-LOADING       PIC X(5).
           05  JOUS-REMARKS               PIC X(120).
           05  JOUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUS-FILLER          PIC X(18).
