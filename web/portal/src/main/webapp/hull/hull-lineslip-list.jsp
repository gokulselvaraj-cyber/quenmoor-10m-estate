<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-lineslip-list: hull lineslip for the quarter-end accrual --%>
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
  <c:choose>
    <c:when test="${hullLineslip.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(hullLineslip.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${hullLineslip.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullLineslip.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(hullLineslip.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${hullLineslip.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.lineslipNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-lineslip.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.taxAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.currencyCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-lineslip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullLineslip.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-lineslip.cargo-class.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(hullLineslip.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
