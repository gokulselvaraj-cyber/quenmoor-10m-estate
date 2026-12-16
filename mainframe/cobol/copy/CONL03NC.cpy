      * ==================================================================
      * COPYBOOK : CONL03NC - GULF LIABILITY CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL03NC.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONDITION-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(10).
           05  CONL-LIEN-FLAG             PIC X.
           05  CONL-BROKER-REF            PIC X(14).
           05  CONL-VESSEL-NAME           PIC X(40).
           05  CONL-EFFECTIVE-DATE        PIC 9(8).
           05  CONL-EFFECTIVE-DATE-R REDEFINES CONL-EFFECTIVE-DATE.
               10  CONL-YYYY  PIC 9(4).
               10  CONL-MM    PIC 99.
               10  CONL-DD    PIC 99.
           05  CONL-STATUS-CODE           PIC X(3).
           05  CONL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONL-CONTACT-EMAIL         PIC X(80).
           05  CONL-FILLER          PIC X(16).
