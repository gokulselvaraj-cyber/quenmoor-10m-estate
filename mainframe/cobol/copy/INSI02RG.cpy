      * ==================================================================
      * COPYBOOK : INSI02RG - NORDIC INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI02RG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-REMARKS               PIC X(120).
           05  INSI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-FILLER          PIC X(20).
