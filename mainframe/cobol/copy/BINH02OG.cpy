      * ==================================================================
      * COPYBOOK : BINH02OG - NORDIC HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH02OG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(16).
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-PRIORITY              PIC S9(9) COMP.
           05  BINH-LINE-COUNT            PIC S9(9) COMP.
           05  BINH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINH-CANCELLED-FLAG        PIC X.
           05  BINH-FILLER          PIC X(32).
