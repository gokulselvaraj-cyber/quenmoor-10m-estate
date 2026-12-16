<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-deductible-summary: hull deductible before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Deductible" />
</jsp:include>
<div class="qnm-page qnm-hull-deductible">
  <h1>Hull Deductible</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Deductible no</th>
      <th>Hull ref</th>
      <th>Peril code</th>
      <th>Insured name</th>
      <th>Expiry date</th>
      <th>Line count</th>
      <th>Port of discharge</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullDeductibleList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.deductibleNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullDeductible.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${hullDeductible.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-deductible.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${hullDeductible.perilCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-deductible.peril-code.notice" />
    </div>
  </c:if>
  <c:if test="${hullDeductible.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-deductible.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${hullDeductible.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullDeductible.insuredName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-deductible.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${hullDeductible.priority gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-deductible.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="deductibleNo">Deductible no</label>
    <input type="text" id="deductibleNo" name="deductibleNo" value="${fn:escapeXml(hullDeductible.deductibleNo)}" />
    <span class="hint"><fmt:message key="hint.deductible-no" /></span>
  </div>
  <c:if test="${hullDeductible.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-deductible.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDeductible.deductibleNo == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDeductible.insuredName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-deductible.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullDeductible.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDeductible.insuredName == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDeductible.insuredName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDeductible.priority == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDeductible.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullDeductible.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-deductible.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(hullDeductible.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDeductible.quantity == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.quantity}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(hullDeductible.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(hullDeductible.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullDeductible.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${hullDeductible.deductibleNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-deductible.deductible-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullDeductible.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullDeductible.remarks == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(hullDeductible.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(hullDeductible.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(hullDeductible.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDeductible.insuredName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(hullDeductible.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${hullDeductible.deductibleNo == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullDeductible.deductibleNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
