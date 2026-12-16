      * ==================================================================
      * COPYBOOK : HOLO01OZ - AMER OFFSHORE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLO01OZ.
           05  HOLO-REC-TYPE        PIC X(2).
           05  HOLO-HOLD-NO               PIC X(12).
           05  HOLO-OFFSHORE-REF          PIC X(12).
           05  HOLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLO-APPROVED-FLAG         PIC X.
           05  HOLO-CANCELLED-FLAG        PIC X.
           05  HOLO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLO-UPDATED-TS            PIC X(26).
           05  HOLO-PRIORITY              PIC S9(9) COMP.
           05  HOLO-STATUS-CODE           PIC X(3).
           05  HOLO-VESSEL-NAME           PIC X(40).
           05  HOLO-LINE-COUNT            PIC S9(9) COMP.
           05  HOLO-COUNTRY-CODE          PIC X(2).
           05  HOLO-FILLER          PIC X(27).
