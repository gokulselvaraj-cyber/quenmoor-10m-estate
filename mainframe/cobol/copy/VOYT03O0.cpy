      * ==================================================================
      * COPYBOOK : VOYT03O0 - GULF TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT03O0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-QUANTITY              PIC S9(9) COMP.
           05  VOYT-PRIORITY              PIC S9(9) COMP.
           05  VOYT-PORT-OF-LOADING       PIC X(5).
           05  VOYT-LINE-COUNT            PIC S9(9) COMP.
           05  VOYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-CARGO-CLASS           PIC X(4).
           05  VOYT-SURVEYOR-REF          PIC X(12).
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-FILLER          PIC X(16).
