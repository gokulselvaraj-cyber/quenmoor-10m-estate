<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-certificate-detail: transit certificate for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Certificate" />
</jsp:include>
<div class="qnm-page qnm-transit-certificate">
  <h1>Transit Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Transit ref</th>
      <th>Status code</th>
      <th>Country code</th>
      <th>Surveyor ref</th>
      <th>Currency code</th>
      <th>Tax amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${transitCertificate.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitCertificate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitCertificate.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-certificate.contact-email.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(transitCertificate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${transitCertificate.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-certificate.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(transitCertificate.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitCertificate.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitCertificate.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCertificate.currencyCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCertificate.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-certificate.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitCertificate.transitRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-certificate.transit-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
