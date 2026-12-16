      * ==================================================================
      * COPYBOOK : ROUI00Q0 - EMEA INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI00Q0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(16).
           05  ROUI-PRIORITY              PIC S9(9) COMP.
           05  ROUI-APPROVED-FLAG         PIC X.
           05  ROUI-CONTACT-EMAIL         PIC X(80).
           05  ROUI-EFFECTIVE-DATE        PIC 9(8).
           05  ROUI-EFFECTIVE-DATE-R REDEFINES ROUI-EFFECTIVE-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-INSURED-NAME          PIC X(60).
           05  ROUI-STATUS-CODE           PIC X(3).
           05  ROUI-VESSEL-NAME           PIC X(40).
           05  ROUI-BROKER-REF            PIC X(14).
           05  ROUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUI-LIEN-FLAG             PIC X.
           05  ROUI-FILLER          PIC X(16).
