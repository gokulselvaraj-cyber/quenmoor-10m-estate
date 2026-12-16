      * ==================================================================
      * COPYBOOK : ENDM00F5 - MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM00F5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-LIEN-FLAG             PIC X.
           05  ENDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDM-TREATY-REF            PIC X(12).
           05  ENDM-EXPIRY-DATE           PIC 9(8).
           05  ENDM-EXPIRY-DATE-R REDEFINES ENDM-EXPIRY-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-LINE-COUNT            PIC S9(9) COMP.
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-BROKER-REF            PIC X(14).
           05  ENDM-FILLER          PIC X(33).
