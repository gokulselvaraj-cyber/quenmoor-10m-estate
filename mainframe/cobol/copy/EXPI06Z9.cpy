      * ==================================================================
      * COPYBOOK : EXPI06Z9 - NORDIC1INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI06Z9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-APPROVED-FLAG         PIC X.
           05  EXPI-TREATY-REF            PIC X(12).
           05  EXPI-REMARKS               PIC X(120).
           05  EXPI-BROKER-REF            PIC X(14).
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-COUNTRY-CODE          PIC X(2).
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-CANCELLED-FLAG        PIC X.
           05  EXPI-LINE-COUNT            PIC S9(9) COMP.
           05  EXPI-STATUS-CODE           PIC X(3).
           05  EXPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
