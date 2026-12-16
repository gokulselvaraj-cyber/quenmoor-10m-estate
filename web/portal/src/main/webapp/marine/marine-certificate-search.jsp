<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-certificate-search: marine certificate for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Certificate" />
</jsp:include>
<div class="qnm-page qnm-marine-certificate">
  <h1>Marine Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Expiry date</th>
      <th>Gross weight kg</th>
      <th>Lien flag</th>
      <th>Surveyor ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineCertificate.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCertificate.grossWeightKg == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCertificate.settlementDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCertificate.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCertificate.marineRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCertificate.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineCertificate.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCertificate.certificateNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCertificate.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-certificate.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineCertificate.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marineCertificate.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineCertificate.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marineCertificate.certificateNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-certificate.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineCertificate.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineCertificate.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCertificate.certificateNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(marineCertificate.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:if test="${marineCertificate.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.certificateNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCertificate.remarks == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineCertificate.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(marineCertificate.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${marineCertificate.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineCertificate.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-certificate.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marineCertificate.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${marineCertificate.remarks == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineCertificate.lienFlag == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCertificate.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-certificate.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCertificate.insuredName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineCertificate.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-certificate.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineCertificate.certificateNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
