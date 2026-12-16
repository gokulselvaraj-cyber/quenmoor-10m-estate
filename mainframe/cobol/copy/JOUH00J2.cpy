      * ==================================================================
      * COPYBOOK : JOUH00J2 - HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH00J2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(10).
           05  JOUH-TREATY-REF            PIC X(12).
           05  JOUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUH-CREATED-BY            PIC X(12).
           05  JOUH-BROKER-REF            PIC X(14).
           05  JOUH-CARGO-CLASS           PIC X(4).
           05  JOUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-FILLER          PIC X(30).
