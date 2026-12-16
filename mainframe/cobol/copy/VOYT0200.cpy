      * ==================================================================
      * COPYBOOK : VOYT0200 - AMER TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT0200.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-CONTACT-EMAIL         PIC X(80).
           05  VOYT-REMARKS               PIC X(120).
           05  VOYT-APPROVED-FLAG         PIC X.
           05  VOYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYT-QUANTITY              PIC S9(9) COMP.
           05  VOYT-INSURED-NAME          PIC X(60).
           05  VOYT-UPDATED-TS            PIC X(26).
           05  VOYT-CREATED-TS            PIC X(26).
           05  VOYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYT-LINE-COUNT            PIC S9(9) COMP.
           05  VOYT-CREATED-BY            PIC X(12).
           05  VOYT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYT-FILLER          PIC X(16).
