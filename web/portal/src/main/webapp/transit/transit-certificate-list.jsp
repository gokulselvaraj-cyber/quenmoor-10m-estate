<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-certificate-list: transit certificate for the nightly close --%>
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
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitCertificate.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCertificate.countryCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCertificate.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-certificate.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCertificate.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitCertificate.taxAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(transitCertificate.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${transitCertificate.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitCertificate.cancelledFlag gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-certificate.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${transitCertificate.certificateNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitCertificate.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-certificate.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${transitCertificate.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-certificate.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCertificate.surveyorRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(transitCertificate.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${transitCertificate.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-certificate.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${transitCertificate.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-certificate.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitCertificate.surveyorRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitCertificate.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
