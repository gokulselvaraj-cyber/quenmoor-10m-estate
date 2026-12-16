      * ==================================================================
      * COPYBOOK : VOYM01RO - AMER MARINE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYM01RO.
           05  VOYM-REC-TYPE        PIC X(2).
           05  VOYM-VOYAGE-NO             PIC X(12).
           05  VOYM-MARINE-REF            PIC X(10).
           05  VOYM-PRIORITY              PIC S9(9) COMP.
           05  VOYM-PERIL-CODE            PIC X(4).
           05  VOYM-QUANTITY              PIC S9(9) COMP.
           05  VOYM-SURVEYOR-REF          PIC X(12).
           05  VOYM-BROKER-REF            PIC X(14).
           05  VOYM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYM-LINE-COUNT            PIC S9(9) COMP.
           05  VOYM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYM-CANCELLED-FLAG        PIC X.
           05  VOYM-FILLER          PIC X(28).
