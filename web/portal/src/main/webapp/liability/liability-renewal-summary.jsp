<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-renewal-summary: liability renewal for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Renewal" />
</jsp:include>
<div class="qnm-page qnm-liability-renewal">
  <h1>Liability Renewal</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Renewal no</th>
      <th>Liability ref</th>
      <th>Broker ref</th>
      <th>Country code</th>
      <th>Container count</th>
      <th>Priority</th>
      <th>Deductible amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityRenewalList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.renewalNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityRenewal.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityRenewal.ratePct == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityRenewal.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityRenewal.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${liabilityRenewal.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-renewal.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRenewal.liabilityRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityRenewal.renewalNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.renewalNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRenewal.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRenewal.ratePct == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRenewal.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityRenewal.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityRenewal.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityRenewal.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityRenewal.renewalNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-renewal.renewal-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
