<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-lineslip-edit: hull lineslip for the monthly bordereau --%>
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
  <c:if test="${hullLineslip.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.taxAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLineslip.approvedFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullLineslip.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(hullLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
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
  <c:choose>
    <c:when test="${hullLineslip.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullLineslip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullLineslip.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.updatedTs == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullLineslip.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${hullLineslip.cargoClass gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullLineslip.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLineslip.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(hullLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.lineslipNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(hullLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullLineslip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.taxAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullLineslip.sumInsured == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullLineslip.portOfDischarge gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullLineslip.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(hullLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
