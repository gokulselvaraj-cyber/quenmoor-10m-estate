      * ==================================================================
      * COPYBOOK : AUDI02KW - NORDIC INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI02KW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(10).
           05  AUDI-CREATED-BY            PIC X(12).
           05  AUDI-UPDATED-TS            PIC X(26).
           05  AUDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDI-VESSEL-NAME           PIC X(40).
           05  AUDI-SETTLEMENT-DATE       PIC 9(8).
           05  AUDI-SETTLEMENT-DATE-R REDEFINES AUDI-SETTLEMENT-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-CANCELLED-FLAG        PIC X.
           05  AUDI-TREATY-REF            PIC X(12).
           05  AUDI-LINE-COUNT            PIC S9(9) COMP.
           05  AUDI-FILLER          PIC X(24).
