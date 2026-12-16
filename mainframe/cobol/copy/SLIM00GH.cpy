      * ==================================================================
      * COPYBOOK : SLIM00GH - MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM00GH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(16).
           05  SLIM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIM-VOYAGE-REF            PIC X(16).
           05  SLIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-INSURED-NAME          PIC X(60).
           05  SLIM-LINE-COUNT            PIC S9(9) COMP.
           05  SLIM-CANCELLED-FLAG        PIC X.
           05  SLIM-REMARKS               PIC X(120).
           05  SLIM-STATUS-CODE           PIC X(3).
           05  SLIM-FILLER          PIC X(33).
