      * ==================================================================
      * COPYBOOK : EXPH007X - HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH007X.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(10).
           05  EXPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPH-LINE-COUNT            PIC S9(9) COMP.
           05  EXPH-VESSEL-NAME           PIC X(40).
           05  EXPH-CREATED-BY            PIC X(12).
           05  EXPH-COUNTRY-CODE          PIC X(2).
           05  EXPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPH-STATUS-CODE           PIC X(3).
           05  EXPH-REMARKS               PIC X(120).
           05  EXPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPH-FILLER          PIC X(37).
