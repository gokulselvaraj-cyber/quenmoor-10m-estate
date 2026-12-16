<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- broker-allocation-search: broker allocation once the treaty year rolls over --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Broker Allocation" />
</jsp:include>
<div class="qnm-page qnm-broker-allocation">
  <h1>Broker Allocation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Allocation no</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
      <th>Surveyor ref</th>
      <th>Net amount</th>
      <th>Created ts</th>
      <th>Priority</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${brokerAllocationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.allocationNo}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${brokerAllocation.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-allocation.priority.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAllocation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-allocation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.createdTs == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAllocation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerAllocation.allocationNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAllocation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${brokerAllocation.allocationNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.allocation-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-allocation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAllocation.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-allocation.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.surveyorRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAllocation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.allocationNo == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.allocationNo}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAllocation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAllocation.grossWeightKg == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.cargoClass gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.cargo-class.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAllocation.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.createdBy == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(brokerAllocation.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAllocation.cargoClass == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerAllocation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(brokerAllocation.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${brokerAllocation.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(brokerAllocation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${brokerAllocation.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="broker-allocation.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${brokerAllocation.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="broker-allocation.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-allocation.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${brokerAllocation.grossWeightKg == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${brokerAllocation.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${brokerAllocation.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="broker-allocation.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
