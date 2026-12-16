<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-certificate-search: liability certificate ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Certificate" />
</jsp:include>
<div class="qnm-page qnm-liability-certificate">
  <h1>Liability Certificate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Certificate no</th>
      <th>Liability ref</th>
      <th>Status code</th>
      <th>Deductible amount</th>
      <th>Treaty ref</th>
      <th>Broker ref</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCertificateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.certificateNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityCertificate.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCertificate.treatyRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCertificate.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-certificate.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCertificate.treatyRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.liability-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCertificate.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-certificate.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCertificate.treatyRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-certificate.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(liabilityCertificate.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${liabilityCertificate.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-certificate.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCertificate.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.certificateNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-certificate.certificate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityCertificate.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(liabilityCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCertificate.effectiveDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCertificate.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCertificate.priority == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCertificate.liabilityRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="certificateNo">Certificate no</label>
    <input type="text" id="certificateNo" name="certificateNo" value="${fn:escapeXml(liabilityCertificate.certificateNo)}" />
    <span class="hint"><fmt:message key="hint.certificate-no" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCertificate.certificateNo == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.certificateNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCertificate.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCertificate.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCertificate.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-certificate.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCertificate.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-certificate.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
