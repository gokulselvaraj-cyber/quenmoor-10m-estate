<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-broker-certificate-list: emea broker certificate when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Broker Certificate" />
</jsp:include>
<div class="qnm-page qnm-emea-broker-certificate">
  <h1>Emea Broker Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Broker ref</th>
      <th>Surveyor ref</th>
      <th>Rate pct</th>
      <th>Insured name</th>
      <th>Peril code</th>
      <th>Treaty ref</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaBrokerCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaBrokerCertificate.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCertificate.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-broker-certificate.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(emeaBrokerCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(emeaBrokerCertificate.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.perilCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.createdBy == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.sumInsured == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCertificate.perilCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-certificate.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCertificate.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-broker-certificate.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(emeaBrokerCertificate.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(emeaBrokerCertificate.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(emeaBrokerCertificate.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaBrokerCertificate.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaBrokerCertificate.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-broker-certificate.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(emeaBrokerCertificate.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaBrokerCertificate.surveyorRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaBrokerCertificate.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
