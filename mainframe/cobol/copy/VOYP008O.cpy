      * ==================================================================
      * COPYBOOK : VOYP008O - PROJECT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYP008O.
           05  VOYP-REC-TYPE        PIC X(2).
           05  VOYP-VOYAGE-NO             PIC X(12).
           05  VOYP-PROJECT-REF           PIC X(16).
           05  VOYP-CREATED-TS            PIC X(26).
           05  VOYP-LINE-COUNT            PIC S9(9) COMP.
           05  VOYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYP-PERIL-CODE            PIC X(4).
           05  VOYP-LIEN-FLAG             PIC X.
           05  VOYP-APPROVED-FLAG         PIC X.
           05  VOYP-VESSEL-NAME           PIC X(40).
           05  VOYP-INSURED-NAME          PIC X(60).
           05  VOYP-FILLER          PIC X(16).
