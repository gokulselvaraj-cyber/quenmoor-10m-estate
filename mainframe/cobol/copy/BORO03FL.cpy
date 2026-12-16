      * ==================================================================
      * COPYBOOK : BORO03FL - GULF OFFSHORE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORO03FL.
           05  BORO-REC-TYPE        PIC X(2).
           05  BORO-BORDEREAU-NO          PIC X(12).
           05  BORO-OFFSHORE-REF          PIC X(12).
           05  BORO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORO-BROKER-REF            PIC X(14).
           05  BORO-LINE-COUNT            PIC S9(9) COMP.
           05  BORO-INSURED-NAME          PIC X(60).
           05  BORO-CREATED-BY            PIC X(12).
           05  BORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORO-COUNTRY-CODE          PIC X(2).
           05  BORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORO-LIEN-FLAG             PIC X.
           05  BORO-CARGO-CLASS           PIC X(4).
           05  BORO-FILLER          PIC X(25).
