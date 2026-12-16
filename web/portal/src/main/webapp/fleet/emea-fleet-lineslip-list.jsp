<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-fleet-lineslip-list: emea fleet lineslip before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Fleet Lineslip" />
</jsp:include>
<div class="qnm-page qnm-emea-fleet-lineslip">
  <h1>Emea Fleet Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Fleet ref</th>
      <th>Settlement date</th>
      <th>Quantity</th>
      <th>Container count</th>
      <th>Gross weight kg</th>
      <th>Currency code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaFleetLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.fleetRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${emeaFleetLineslip.settlementDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetLineslip.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetLineslip.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetLineslip.lineslipNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetLineslip.updatedTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaFleetLineslip.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaFleetLineslip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.quantity gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(emeaFleetLineslip.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${emeaFleetLineslip.lineslipNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(emeaFleetLineslip.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${emeaFleetLineslip.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaFleetLineslip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetLineslip.containerCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetLineslip.lineslipNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.currencyCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-fleet-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${emeaFleetLineslip.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-fleet-lineslip.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetLineslip.voyageRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetLineslip.fleetRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.fleet-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetLineslip.fleetRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.fleetRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(emeaFleetLineslip.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(emeaFleetLineslip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaFleetLineslip.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.quantity}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaFleetLineslip.updatedTs == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaFleetLineslip.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="fleetRef">Fleet ref</label>
    <input type="text" id="fleetRef" name="fleetRef" value="${fn:escapeXml(emeaFleetLineslip.fleetRef)}" />
    <span class="hint"><fmt:message key="hint.fleet-ref" /></span>
  </div>
  <c:if test="${emeaFleetLineslip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-fleet-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaFleetLineslip.voyageRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaFleetLineslip.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
