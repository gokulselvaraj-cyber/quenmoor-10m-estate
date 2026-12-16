      * ==================================================================
      * COPYBOOK : HOLS045B - BALTIC STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS045B.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(10).
           05  HOLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLS-CREATED-BY            PIC X(12).
           05  HOLS-BROKER-REF            PIC X(14).
           05  HOLS-CARGO-CLASS           PIC X(4).
           05  HOLS-PORT-OF-LOADING       PIC X(5).
           05  HOLS-CONTACT-EMAIL         PIC X(80).
           05  HOLS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLS-FILLER          PIC X(39).
