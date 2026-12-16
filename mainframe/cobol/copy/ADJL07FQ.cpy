      * ==================================================================
      * COPYBOOK : ADJL07FQ - IBERIA1LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL07FQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(10).
           05  ADJL-PRIORITY              PIC S9(9) COMP.
           05  ADJL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJL-APPROVED-FLAG         PIC X.
           05  ADJL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJL-CANCELLED-FLAG        PIC X.
           05  ADJL-LIEN-FLAG             PIC X.
           05  ADJL-LINE-COUNT            PIC S9(9) COMP.
           05  ADJL-FILLER          PIC X(30).
