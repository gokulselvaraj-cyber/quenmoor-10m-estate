      * ==================================================================
      * COPYBOOK : VOYP044O - BALTIC PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP044O.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(10).
           05  VOYP-EXPIRY-DATE           PIC 9(8).
           05  VOYP-EXPIRY-DATE-R REDEFINES VOYP-EXPIRY-DATE.
               10  VOYP-YYYY  PIC 9(4).
               10  VOYP-MM    PIC 99.
               10  VOYP-DD    PIC 99.
           05  VOYP-TREATY-REF            PIC X(12).
           05  VOYP-UPDATED-TS            PIC X(26).
           05  VOYP-CURRENCY-CODE         PIC X(3).
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-PRIORITY              PIC S9(9) COMP.
           05  VOYP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-FILLER          PIC X(16).
