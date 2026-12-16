      * ==================================================================
      * COPYBOOK : AUDH00TK - EMEA HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH00TK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(16).
           05  AUDH-CANCELLED-FLAG        PIC X.
           05  AUDH-APPROVED-FLAG         PIC X.
           05  AUDH-CREATED-BY            PIC X(12).
           05  AUDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-VOYAGE-REF            PIC X(16).
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDH-FILLER          PIC X(24).
