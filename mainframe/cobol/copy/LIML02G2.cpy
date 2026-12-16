      * ==================================================================
      * COPYBOOK : LIML02G2 - NORDIC LIABILITY LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIML02G2.
           05  LIML-REC-TYPE        PIC X(2).
           05  LIML-LIMIT-NO              PIC X(12).
           05  LIML-LIABILITY-REF         PIC X(12).
           05  LIML-SURVEYOR-REF          PIC X(12).
           05  LIML-PRIORITY              PIC S9(9) COMP.
           05  LIML-COUNTRY-CODE          PIC X(2).
           05  LIML-LIEN-FLAG             PIC X.
           05  LIML-BROKER-REF            PIC X(14).
           05  LIML-QUANTITY              PIC S9(9) COMP.
           05  LIML-TREATY-REF            PIC X(12).
           05  LIML-CONTACT-EMAIL         PIC X(80).
           05  LIML-PORT-OF-LOADING       PIC X(5).
           05  LIML-STATUS-CODE           PIC X(3).
           05  LIML-FILLER          PIC X(18).
