<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-peril-search: marine peril so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Peril" />
</jsp:include>
<div class="qnm-page qnm-marine-peril">
  <h1>Marine Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Marine ref</th>
      <th>Rate pct</th>
      <th>Settlement date</th>
      <th>Vessel name</th>
      <th>Line count</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marinePerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marinePeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marinePeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marinePeril.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-peril.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePeril.taxAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePeril.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePeril.netAmount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marinePeril.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePeril.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePeril.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marinePeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marinePeril.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-peril.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePeril.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marinePeril.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marinePeril.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(marinePeril.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${marinePeril.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePeril.netAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marinePeril.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marinePeril.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marinePeril.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marinePeril.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marinePeril.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePeril.treatyRef == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marinePeril.marineRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(marinePeril.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marinePeril.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marinePeril.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marinePeril.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marinePeril.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${marinePeril.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marinePeril.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:if test="${marinePeril.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePeril.ratePct == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marinePeril.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
