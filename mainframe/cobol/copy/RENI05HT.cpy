      * ==================================================================
      * COPYBOOK : RENI05HT - EMEA1INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI05HT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(10).
           05  RENI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENI-VOYAGE-REF            PIC X(16).
           05  RENI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENI-APPROVED-FLAG         PIC X.
           05  RENI-CREATED-BY            PIC X(12).
           05  RENI-STATUS-CODE           PIC X(3).
           05  RENI-LINE-COUNT            PIC S9(9) COMP.
           05  RENI-CREATED-TS            PIC X(26).
           05  RENI-LIEN-FLAG             PIC X.
           05  RENI-FILLER          PIC X(33).
