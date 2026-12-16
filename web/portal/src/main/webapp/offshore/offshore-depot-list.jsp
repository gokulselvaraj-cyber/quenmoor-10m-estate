<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-depot-list: offshore depot when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Offshore Depot" />
</jsp:include>
<div class="qnm-page qnm-offshore-depot">
  <h1>Offshore Depot</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Depot no</th>
      <th>Offshore ref</th>
      <th>Settlement date</th>
      <th>Rate pct</th>
      <th>Quantity</th>
      <th>Port of loading</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${offshoreDepotList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.depotNo}" /></td>
          <td><c:out value="${row.offshoreRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(offshoreDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <c:choose>
    <c:when test="${offshoreDepot.offshoreRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.offshoreRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreDepot.lineCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDepot.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(offshoreDepot.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${offshoreDepot.depotNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.depot-no.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.statusCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDepot.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreDepot.depotNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(offshoreDepot.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${offshoreDepot.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-depot.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDepot.depotNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDepot.ratePct gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDepot.depotNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.depotNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${offshoreDepot.settlementDate == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${offshoreDepot.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.status-code.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
