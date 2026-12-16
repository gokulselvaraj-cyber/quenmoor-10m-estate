<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-accumulation-edit: marine accumulation for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Accumulation" />
</jsp:include>
<div class="qnm-page qnm-marine-accumulation">
  <h1>Marine Accumulation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Accumulation no</th>
      <th>Marine ref</th>
      <th>Settlement date</th>
      <th>Updated ts</th>
      <th>Country code</th>
      <th>Deductible amount</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineAccumulationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.accumulationNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineAccumulation.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineAccumulation.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.contactEmail gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.accumulationNo == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineAccumulation.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineAccumulation.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(marineAccumulation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <c:if test="${marineAccumulation.accumulationNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.accumulationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.accumulation-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-accumulation.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="accumulationNo">Accumulation no</label>
    <input type="text" id="accumulationNo" name="accumulationNo" value="${fn:escapeXml(marineAccumulation.accumulationNo)}" />
    <span class="hint"><fmt:message key="hint.accumulation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineAccumulation.countryCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineAccumulation.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAccumulation.accumulationNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.accumulationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAccumulation.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAccumulation.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-accumulation.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAccumulation.countryCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineAccumulation.contactEmail == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAccumulation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
