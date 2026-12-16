<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-warranty-search: hull warranty before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullWarranty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullWarranty.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullWarranty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${hullWarranty.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullWarranty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.insuredName == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullWarranty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${hullWarranty.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullWarranty.ratePct == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullWarranty.warrantyNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.warranty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullWarranty.warrantyNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(hullWarranty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullWarranty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${hullWarranty.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.hullRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.containerCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullWarranty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${hullWarranty.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-warranty.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(hullWarranty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${hullWarranty.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullWarranty.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullWarranty.remarks == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullWarranty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullWarranty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullWarranty.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullWarranty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullWarranty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${hullWarranty.warrantyNo == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullWarranty.warrantyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullWarranty.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-warranty.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(hullWarranty.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
