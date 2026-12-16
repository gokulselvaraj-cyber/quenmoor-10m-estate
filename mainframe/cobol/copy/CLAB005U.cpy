      * ==================================================================
      * COPYBOOK : CLAB005U - BROKER CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB005U.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAUSE-NO             PIC X(12).
           05  CLAB-BROKER-REF            PIC X(10).
           05  CLAB-PRIORITY              PIC S9(9) COMP.
           05  CLAB-INSURED-NAME          PIC X(60).
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-VOYAGE-REF            PIC X(16).
           05  CLAB-COUNTRY-CODE          PIC X(2).
           05  CLAB-LINE-COUNT            PIC S9(9) COMP.
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-CARGO-CLASS           PIC X(4).
           05  CLAB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAB-FILLER          PIC X(34).
