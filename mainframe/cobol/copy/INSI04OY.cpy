      * ==================================================================
      * COPYBOOK : INSI04OY - LEVANT INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI04OY.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-REMARKS               PIC X(120).
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-FILLER          PIC X(26).
