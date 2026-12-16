<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-allocation-summary: inland allocation once the treaty year rolls over --%>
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
  <c:if test="${inlandAllocation.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-allocation.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAllocation.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAllocation.portOfLoading == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAllocation.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-allocation.inland-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAllocation.inlandRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAllocation.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(inlandAllocation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:if test="${inlandAllocation.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAllocation.deductibleAmount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-allocation.deductible-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
