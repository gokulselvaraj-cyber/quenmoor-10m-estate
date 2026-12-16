      * ==================================================================
      * COPYBOOK : VOYT00W0 - EMEA TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT00W0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-INSURED-NAME          PIC X(60).
           05  VOYT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-QUANTITY              PIC S9(9) COMP.
           05  VOYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-APPROVED-FLAG         PIC X.
           05  VOYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-STATUS-CODE           PIC X(3).
           05  VOYT-CURRENCY-CODE         PIC X(3).
           05  VOYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYT-SURVEYOR-REF          PIC X(12).
           05  VOYT-FILLER          PIC X(16).
