<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-lineslip-summary: hull lineslip so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Lineslip" />
</jsp:include>
<div class="qnm-page qnm-hull-lineslip">
  <h1>Hull Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Hull ref</th>
      <th>Tax amount</th>
      <th>Port of discharge</th>
      <th>Approved flag</th>
      <th>Cargo class</th>
      <th>Sum insured</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.approvedFlag}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullLineslip.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.cargoClass == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullLineslip.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.approvedFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(hullLineslip.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${hullLineslip.updatedTs gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullLineslip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${hullLineslip.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLineslip.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.lineslipNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLineslip.lineslipNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullLineslip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLineslip.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullLineslip.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullLineslip.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLineslip.sumInsured == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullLineslip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(hullLineslip.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${hullLineslip.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullLineslip.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullLineslip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.updatedTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.updatedTs}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
