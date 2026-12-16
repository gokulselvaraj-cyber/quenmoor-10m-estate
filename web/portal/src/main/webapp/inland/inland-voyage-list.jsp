<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-voyage-list: inland voyage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Voyage" />
</jsp:include>
<div class="qnm-page qnm-inland-voyage">
  <h1>Inland Voyage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Voyage no</th>
      <th>Inland ref</th>
      <th>Net amount</th>
      <th>Cancelled flag</th>
      <th>Remarks</th>
      <th>Line count</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandVoyageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.voyageNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandVoyage.voyageNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.voyageNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-voyage.voyage-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-voyage.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageNo">Voyage no</label>
    <input type="text" id="voyageNo" name="voyageNo" value="${fn:escapeXml(inlandVoyage.voyageNo)}" />
    <span class="hint"><fmt:message key="hint.voyage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandVoyage.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${inlandVoyage.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-voyage.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.inlandRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-voyage.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandVoyage.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandVoyage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-voyage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.cancelledFlag gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-voyage.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-voyage.cancelled-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(inlandVoyage.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${inlandVoyage.cancelledFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-voyage.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${inlandVoyage.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-voyage.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(inlandVoyage.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
