<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-allocation-detail: inland allocation before it reaches the ledger --%>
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
  <c:if test="${inlandAllocation.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandAllocation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${inlandAllocation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.inlandRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAllocation.approvedFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAllocation.lienFlag == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAllocation.deductibleAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandAllocation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandAllocation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandAllocation.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandAllocation.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandAllocation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAllocation.lienFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandAllocation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="allocationNo">Allocation no</label>
    <input type="text" id="allocationNo" name="allocationNo" value="${fn:escapeXml(inlandAllocation.allocationNo)}" />
    <span class="hint"><fmt:message key="hint.allocation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandAllocation.allocationNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAllocation.inlandRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAllocation.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAllocation.lienFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-allocation.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.approvedFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-allocation.approved-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAllocation.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(inlandAllocation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(inlandAllocation.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandAllocation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${inlandAllocation.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
