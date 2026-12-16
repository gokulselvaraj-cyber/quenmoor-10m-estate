<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- offshore-depot-summary: offshore depot so finance can reconcile --%>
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
  <c:if test="${offshoreDepot.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-depot.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(offshoreDepot.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${offshoreDepot.settlementDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreDepot.portOfLoading gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-depot.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDepot.statusCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(offshoreDepot.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${offshoreDepot.offshoreRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.offshore-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(offshoreDepot.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="depotNo">Depot no</label>
    <input type="text" id="depotNo" name="depotNo" value="${fn:escapeXml(offshoreDepot.depotNo)}" />
    <span class="hint"><fmt:message key="hint.depot-no" /></span>
  </div>
  <c:if test="${offshoreDepot.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="offshore-depot.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.offshoreRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="offshore-depot.offshore-ref.notice" />
    </div>
  </c:if>
  <c:if test="${offshoreDepot.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="offshore-depot.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${offshoreDepot.ratePct == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${offshoreDepot.ratePct}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
