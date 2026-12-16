      * ==================================================================
      * COPYBOOK : INSP034A - IBERIA PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP034A.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-REMARKS               PIC X(120).
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-VESSEL-NAME           PIC X(40).
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-FILLER          PIC X(26).
