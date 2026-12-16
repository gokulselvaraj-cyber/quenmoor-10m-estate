      * ==================================================================
      * COPYBOOK : VOYS0070 - STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS0070.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(16).
           05  VOYS-APPROVED-FLAG         PIC X.
           05  VOYS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYS-INSURED-NAME          PIC X(60).
           05  VOYS-VOYAGE-REF            PIC X(16).
           05  VOYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYS-LINE-COUNT            PIC S9(9) COMP.
           05  VOYS-LIEN-FLAG             PIC X.
           05  VOYS-FILLER          PIC X(28).
