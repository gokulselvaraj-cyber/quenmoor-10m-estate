      * ==================================================================
      * COPYBOOK : VOYT0840 - GULF1TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT0840.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(10).
           05  VOYT-STATUS-CODE           PIC X(3).
           05  VOYT-LIEN-FLAG             PIC X.
           05  VOYT-CREATED-BY            PIC X(12).
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-CREATED-TS            PIC X(26).
           05  VOYT-INSURED-NAME          PIC X(60).
           05  VOYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-FILLER          PIC X(16).
