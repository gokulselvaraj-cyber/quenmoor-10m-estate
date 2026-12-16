      * ==================================================================
      * COPYBOOK : INSB06YF - NORDIC1BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB06YF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-LINE-COUNT            PIC S9(9) COMP.
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-FILLER          PIC X(31).
