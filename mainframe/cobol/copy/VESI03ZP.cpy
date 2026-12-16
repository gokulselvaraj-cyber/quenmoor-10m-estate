      * ==================================================================
      * COPYBOOK : VESI03ZP - BALTIC INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI03ZP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(16).
           05  VESI-QUANTITY              PIC S9(9) COMP.
           05  VESI-VESSEL-NAME           PIC X(40).
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-CREATED-BY            PIC X(12).
           05  VESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESI-BROKER-REF            PIC X(14).
           05  VESI-CONTACT-EMAIL         PIC X(80).
           05  VESI-FILLER          PIC X(29).
