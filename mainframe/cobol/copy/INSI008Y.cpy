      * ==================================================================
      * COPYBOOK : INSI008Y - INLAND INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI008Y.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSPECTION-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-STATUS-CODE           PIC X(3).
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-FILLER          PIC X(26).
