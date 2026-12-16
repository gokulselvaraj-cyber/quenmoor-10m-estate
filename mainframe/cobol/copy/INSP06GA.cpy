      * ==================================================================
      * COPYBOOK : INSP06GA - AMER1PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP06GA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-PORT-OF-DISCHARGE     PIC X(5).
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-CANCELLED-FLAG        PIC X.
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(26).
