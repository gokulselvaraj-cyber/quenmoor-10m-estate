<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-storage-rate-list: emea storage rate before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Storage Rate" />
</jsp:include>
<div class="qnm-page qnm-emea-storage-rate">
  <h1>Emea Storage Rate</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Rate no</th>
      <th>Storage ref</th>
      <th>Gross amount</th>
      <th>Created ts</th>
      <th>Country code</th>
      <th>Treaty ref</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaStorageRateList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.rateNo}" /></td>
          <td><c:out value="${row.storageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaStorageRate.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-rate.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRate.countryCode == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRate.rateNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-rate.rate-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(emeaStorageRate.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(emeaStorageRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaStorageRate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRate.createdTs == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageRate.taxAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRate.rateNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-rate.rate-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRate.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-rate.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaStorageRate.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-storage-rate.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRate.containerCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaStorageRate.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRate.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-storage-rate.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaStorageRate.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(emeaStorageRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="rateNo">Rate no</label>
    <input type="text" id="rateNo" name="rateNo" value="${fn:escapeXml(emeaStorageRate.rateNo)}" />
    <span class="hint"><fmt:message key="hint.rate-no" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRate.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaStorageRate.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaStorageRate.currencyCode == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaStorageRate.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaStorageRate.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-storage-rate.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaStorageRate.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
