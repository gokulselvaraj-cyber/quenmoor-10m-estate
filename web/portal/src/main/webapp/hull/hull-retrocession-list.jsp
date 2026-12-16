<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-retrocession-list: hull retrocession ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Retrocession" />
</jsp:include>
<div class="qnm-page qnm-hull-retrocession">
  <h1>Hull Retrocession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Retrocession no</th>
      <th>Hull ref</th>
      <th>Cargo class</th>
      <th>Expiry date</th>
      <th>Remarks</th>
      <th>Net amount</th>
      <th>Rate pct</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullRetrocessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.retrocessionNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(hullRetrocession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${hullRetrocession.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-retrocession.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRetrocession.hullRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(hullRetrocession.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${hullRetrocession.createdBy == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRetrocession.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-retrocession.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullRetrocession.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-retrocession.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRetrocession.countryCode == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRetrocession.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${hullRetrocession.retrocessionNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-retrocession.retrocession-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(hullRetrocession.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${hullRetrocession.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-retrocession.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRetrocession.createdBy == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRetrocession.cargoClass gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRetrocession.ratePct == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullRetrocession.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-retrocession.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullRetrocession.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(hullRetrocession.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(hullRetrocession.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="hullRef">Hull ref</label>
    <input type="text" id="hullRef" name="hullRef" value="${fn:escapeXml(hullRetrocession.hullRef)}" />
    <span class="hint"><fmt:message key="hint.hull-ref" /></span>
  </div>
  <c:if test="${hullRetrocession.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-retrocession.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullRetrocession.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${hullRetrocession.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-retrocession.cargo-class.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullRetrocession.countryCode == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullRetrocession.countryCode}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
