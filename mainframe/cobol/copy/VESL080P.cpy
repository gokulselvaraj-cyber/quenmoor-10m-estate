      * ==================================================================
      * COPYBOOK : VESL080P - GULF1LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL080P.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(16).
           05  VESL-SURVEYOR-REF          PIC X(12).
           05  VESL-STATUS-CODE           PIC X(3).
           05  VESL-CREATED-TS            PIC X(26).
           05  VESL-CURRENCY-CODE         PIC X(3).
           05  VESL-PERIL-CODE            PIC X(4).
           05  VESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESL-LINE-COUNT            PIC S9(9) COMP.
           05  VESL-FILLER          PIC X(17).
