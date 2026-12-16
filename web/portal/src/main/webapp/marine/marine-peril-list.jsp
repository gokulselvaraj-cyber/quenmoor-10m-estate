<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-peril-list: marine peril when the vessel changes flag --%>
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
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marinePeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marinePeril.priority gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-peril.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marinePeril.perilNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marinePeril.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marinePeril.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-peril.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${marinePeril.perilNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-peril.peril-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilNo">Peril no</label>
    <input type="text" id="perilNo" name="perilNo" value="${fn:escapeXml(marinePeril.perilNo)}" />
    <span class="hint"><fmt:message key="hint.peril-no" /></span>
  </div>
  <c:if test="${marinePeril.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-peril.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marinePeril.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marinePeril.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePeril.perilNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marinePeril.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marinePeril.settlementDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marinePeril.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
