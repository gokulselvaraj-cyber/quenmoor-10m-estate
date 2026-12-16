<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-allocation-edit: inland allocation for the quarter-end accrual --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Allocation" />
</jsp:include>
<div class="qnm-page qnm-inland-allocation">
  <h1>Inland Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Inland ref</th>
      <th>Deductible amount</th>
      <th>Lien flag</th>
      <th>Gross weight kg</th>
      <th>Cancelled flag</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(inlandAllocation.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${inlandAllocation.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandAllocation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(inlandAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAllocation.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandAllocation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${inlandAllocation.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.effective-date.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
