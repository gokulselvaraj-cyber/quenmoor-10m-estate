      * ==================================================================
      * COPYBOOK : DEPT025L - AMER TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT025L.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(16).
           05  DEPT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPT-QUANTITY              PIC S9(9) COMP.
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-LINE-COUNT            PIC S9(9) COMP.
           05  DEPT-TREATY-REF            PIC X(12).
           05  DEPT-VOYAGE-REF            PIC X(16).
           05  DEPT-CREATED-BY            PIC X(12).
           05  DEPT-COUNTRY-CODE          PIC X(2).
           05  DEPT-FILLER          PIC X(25).
