      * ==================================================================
      * COPYBOOK : HOLI05RN - APAC1INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI05RN.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(10).
           05  HOLI-BROKER-REF            PIC X(14).
           05  HOLI-SURVEYOR-REF          PIC X(12).
           05  HOLI-PRIORITY              PIC S9(9) COMP.
           05  HOLI-TREATY-REF            PIC X(12).
           05  HOLI-LINE-COUNT            PIC S9(9) COMP.
           05  HOLI-CREATED-BY            PIC X(12).
           05  HOLI-CONTACT-EMAIL         PIC X(80).
           05  HOLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLI-QUANTITY              PIC S9(9) COMP.
           05  HOLI-FILLER          PIC X(27).
