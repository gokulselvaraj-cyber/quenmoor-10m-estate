<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-depot-list: marine depot after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Depot" />
</jsp:include>
<div class="qnm-page qnm-marine-depot">
  <h1>Marine Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Marine ref</th>
      <th>Created by</th>
      <th>Broker ref</th>
      <th>Container count</th>
      <th>Port of loading</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineDepot.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDepot.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(marineDepot.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${marineDepot.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineDepot.brokerRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDepot.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-depot.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineDepot.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineDepot.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-depot.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineDepot.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineDepot.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineDepot.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDepot.depotNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineDepot.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-depot.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineDepot.portOfDischarge == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineDepot.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
