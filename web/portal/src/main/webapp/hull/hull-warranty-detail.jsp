<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-warranty-detail: hull warranty when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Warranty" />
</jsp:include>
<div class="qnm-page qnm-hull-warranty">
  <h1>Hull Warranty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Warranty no</th>
      <th>Hull ref</th>
      <th>Rate pct</th>
      <th>Status code</th>
      <th>Priority</th>
      <th>Container count</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullWarrantyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.warrantyNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${hullWarranty.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullWarranty.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:if test="${hullWarranty.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-warranty.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-warranty.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullWarranty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullWarranty.vesselName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullWarranty.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullWarranty.remarks == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullWarranty.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.hullRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullWarranty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullWarranty.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${hullWarranty.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.warrantyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullWarranty.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.remarks == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullWarranty.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullWarranty.statusCode == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullWarranty.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(hullWarranty.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.hullRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.hullRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
